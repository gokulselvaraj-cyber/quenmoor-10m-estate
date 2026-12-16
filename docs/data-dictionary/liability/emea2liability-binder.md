# Emea2Liability Binder

Finance reconciles the emea2liability binder totals against the ledger at the end of each period.
The emea2liability binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| effective date | date | 8 |

Owner: Reinsurance team.
