# Emea1Marine Retrocession

The nightly batch picks up open emea1marine retrocession records and carries them into the bordereau extract.
The emea1marine retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| country code | code | 2 |
| created ts | ts | 26 |
| priority | int | 3 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Underwriting team.
