# Levant2Liability Port

The nightly batch picks up open levant2liability port records and carries them into the bordereau extract.
The levant2liability port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| created by | str | 12 |

Owner: Operations team.
