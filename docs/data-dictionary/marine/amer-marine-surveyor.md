# Amer Marine Surveyor

The amer marine surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| currency code | code | 3 |
| effective date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Underwriting team.
