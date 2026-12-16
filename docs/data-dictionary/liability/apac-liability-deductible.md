# Apac Liability Deductible

The apac liability deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac liability deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Underwriting team.
