# Emea1Broker Document

The emea1broker document is created when the broker binds cover and is closed once the final settlement is posted.
The emea1broker document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| created by | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
