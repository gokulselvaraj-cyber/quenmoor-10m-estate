# Emea1Offshore Condition

The emea1offshore condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1offshore condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| vessel name | str | 40 |
| effective date | date | 8 |

Owner: Underwriting team.
