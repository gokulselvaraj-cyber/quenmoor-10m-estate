# Levant2Storage Binder

The levant2storage binder is created when the broker binds cover and is closed once the final settlement is posted.
The levant2storage binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
