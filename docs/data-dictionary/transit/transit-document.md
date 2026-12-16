# Transit Document

The transit document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open transit document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| line count | int | 5 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
