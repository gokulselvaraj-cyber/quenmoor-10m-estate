# Nordic Offshore Document

The nordic offshore document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic offshore document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Finance team.
