# Iberia1Marine Warranty

Finance reconciles the iberia1marine warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1marine warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Operations team.
