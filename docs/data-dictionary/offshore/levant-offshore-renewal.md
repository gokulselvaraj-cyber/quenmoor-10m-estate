# Levant Offshore Renewal

The levant offshore renewal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant offshore renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 16 |
| priority | int | 3 |
| country code | code | 2 |
| remarks | str | 120 |
| peril code | code | 4 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
