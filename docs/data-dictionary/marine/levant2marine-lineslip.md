# Levant2Marine Lineslip

The nightly batch picks up open levant2marine lineslip records and carries them into the bordereau extract.
Finance reconciles the levant2marine lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Operations team.
