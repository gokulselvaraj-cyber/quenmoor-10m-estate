# Baltic1Offshore Route

The nightly batch picks up open baltic1offshore route records and carries them into the bordereau extract.
Every change to a baltic1offshore route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Claims team.
