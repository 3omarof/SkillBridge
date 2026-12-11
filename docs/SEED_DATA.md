# Development seed data

The static fixture set creates three strong mutual pairs:

- Ava Chen and Noah Hassan: Ava offers C++ and wants UI/UX; Noah offers UI/UX and wants C++.
- Mia Patel and Omar Farouk: Mia offers Spanish and wants Illustration; Omar offers Illustration and wants Spanish.
- Sara Ali and Yusuf Nabil: Sara offers SEO and wants Portrait Photography; Yusuf offers Portrait Photography and wants SEO.

Edge cases:

- Mateo Ruiz wants English, while Lina Mostafa offers English but wants Python: this is an intentional one-way overlap for Mateo/Lina.
- Priya Shah offers Python and has zero wanted skills, exercising zero-denominator scoring.
- Ethan Kim provides an additional unmatched profile.

All fixture emails use the reserved `.test` domain. Passwords are never stored in this JSON; the startup seeder hashes the development seed password from `SKILLBRIDGE_SEED_PASSWORD` or its documented development-only fallback.

Noah's offered UI/UX proficiency is Intermediate while Ava's offered C++ proficiency is Advanced. This keeps their mutual score at 100 and makes the weighted score 83, which demonstrates the matching strategies distinctly in the Phase 3 walkthrough.
