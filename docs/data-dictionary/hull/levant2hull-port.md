# Levant2Hull Port

The nightly batch picks up open levant2hull port records and carries them into the bordereau extract.
The levant2hull port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| peril code | code | 4 |
| vessel name | str | 40 |
| country code | code | 2 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Underwriting team.
