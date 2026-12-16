# Amer Transit Treaty

Finance reconciles the amer transit treaty totals against the ledger at the end of each period.
The amer transit treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| vessel name | str | 40 |
| insured name | str | 60 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| priority | int | 3 |
| created by | str | 12 |

Owner: Operations team.
