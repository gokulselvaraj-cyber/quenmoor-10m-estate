# Levant2Hull Inspection

The nightly batch picks up open levant2hull inspection records and carries them into the bordereau extract.
The levant2hull inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| line count | int | 5 |
| tax amount | dec | 13 |
| priority | int | 3 |
| created by | str | 12 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Underwriting team.
