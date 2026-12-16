# Emea1Storage Policy

The emea1storage policy is created when the broker binds cover and is closed once the final settlement is posted.
The emea1storage policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |

Owner: Reinsurance team.
