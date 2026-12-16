# Emea2Storage Retrocession

The emea2storage retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The emea2storage retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| priority | int | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Claims team.
