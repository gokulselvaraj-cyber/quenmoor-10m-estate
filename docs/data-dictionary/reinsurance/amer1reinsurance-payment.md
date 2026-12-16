# Amer1Reinsurance Payment

The nightly batch picks up open amer1reinsurance payment records and carries them into the bordereau extract.
The amer1reinsurance payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| status code | code | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
