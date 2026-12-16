# Levant Broker Treaty

The levant broker treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant broker treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 12 |
| sum insured | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Underwriting team.
