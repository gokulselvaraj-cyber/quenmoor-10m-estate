# Baltic1Transit Carrier

The baltic1transit carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1transit carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 16 |
| remarks | str | 120 |
| effective date | date | 8 |
| priority | int | 3 |
| broker ref | str | 14 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |

Owner: Claims team.
