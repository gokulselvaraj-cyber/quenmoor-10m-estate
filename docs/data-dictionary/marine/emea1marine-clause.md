# Emea1Marine Clause

Underwriting authority limits apply to the emea1marine clause; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1marine clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| priority | int | 3 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
