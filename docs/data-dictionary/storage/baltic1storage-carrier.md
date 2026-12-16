# Baltic1Storage Carrier

The baltic1storage carrier is created when the broker binds cover and is closed once the final settlement is posted.
The baltic1storage carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| insured name | str | 60 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
