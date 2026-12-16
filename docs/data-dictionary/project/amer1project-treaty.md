# Amer1Project Treaty

The nightly batch picks up open amer1project treaty records and carries them into the bordereau extract.
The amer1project treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |

Owner: Underwriting team.
