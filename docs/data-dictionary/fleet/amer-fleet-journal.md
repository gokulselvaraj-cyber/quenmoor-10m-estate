# Amer Fleet Journal

The amer fleet journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer fleet journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| effective date | date | 8 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Underwriting team.
