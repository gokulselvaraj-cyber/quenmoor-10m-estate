# Amer1Cargo Premium

Underwriting authority limits apply to the amer1cargo premium; amounts above the limit go to a referral queue.
Every change to a amer1cargo premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| cargo class | code | 4 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
