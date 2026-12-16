# Emea1Storage Salvage

Every change to a emea1storage salvage is written to the audit table with the user id and a timestamp.
The emea1storage salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 10 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Reinsurance team.
