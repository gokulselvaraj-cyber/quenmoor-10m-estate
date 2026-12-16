# Levant2Project Endorsement

The nightly batch picks up open levant2project endorsement records and carries them into the bordereau extract.
The levant2project endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created by | str | 12 |
| broker ref | str | 14 |
| gross amount | dec | 15 |

Owner: Underwriting team.
