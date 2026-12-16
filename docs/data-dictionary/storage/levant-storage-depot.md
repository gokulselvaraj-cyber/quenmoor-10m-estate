# Levant Storage Depot

The nightly batch picks up open levant storage depot records and carries them into the bordereau extract.
The levant storage depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Underwriting team.
