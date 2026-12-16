# Amer1Fleet Deductible

The amer1fleet deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1fleet deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Underwriting team.
