# Baltic1Storage Depot

The baltic1storage depot is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1storage depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 10 |
| peril code | code | 4 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Reinsurance team.
