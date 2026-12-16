# Baltic1Marine Allocation

Every change to a baltic1marine allocation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1marine allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Underwriting team.
