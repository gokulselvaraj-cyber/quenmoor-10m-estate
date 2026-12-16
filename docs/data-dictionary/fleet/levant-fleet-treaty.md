# Levant Fleet Treaty

Underwriting authority limits apply to the levant fleet treaty; amounts above the limit go to a referral queue.
Every change to a levant fleet treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| line count | int | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Operations team.
