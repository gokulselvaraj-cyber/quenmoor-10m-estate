# Amer1Liability Binder

Every change to a amer1liability binder is written to the audit table with the user id and a timestamp.
The amer1liability binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 16 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
