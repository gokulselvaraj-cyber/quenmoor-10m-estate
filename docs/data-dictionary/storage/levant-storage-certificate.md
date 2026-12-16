# Levant Storage Certificate

The levant storage certificate is created when the broker binds cover and is closed once the final settlement is posted.
The levant storage certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| status code | code | 3 |

Owner: Underwriting team.
