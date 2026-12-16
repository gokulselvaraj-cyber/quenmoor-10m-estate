# Nordic1Cargo Journal

The nordic1cargo journal is created when the broker binds cover and is closed once the final settlement is posted.
The nordic1cargo journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 16 |
| peril code | code | 4 |
| currency code | code | 3 |
| net amount | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Claims team.
