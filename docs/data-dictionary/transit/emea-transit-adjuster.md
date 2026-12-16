# Emea Transit Adjuster

The emea transit adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea transit adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Underwriting team.
