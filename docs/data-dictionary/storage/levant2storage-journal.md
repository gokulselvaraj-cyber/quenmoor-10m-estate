# Levant2Storage Journal

The nightly batch picks up open levant2storage journal records and carries them into the bordereau extract.
The levant2storage journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Operations team.
