# Emea2Marine Treaty

Every change to a emea2marine treaty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2marine treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 16 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| status code | code | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| priority | int | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Finance team.
