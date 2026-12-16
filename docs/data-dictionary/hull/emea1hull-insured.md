# Emea1Hull Insured

The nightly batch picks up open emea1hull insured records and carries them into the bordereau extract.
The emea1hull insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 10 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |

Owner: Underwriting team.
