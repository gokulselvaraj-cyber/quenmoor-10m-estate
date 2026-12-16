# Amer Cargo Port

The nightly batch picks up open amer cargo port records and carries them into the bordereau extract.
The amer cargo port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| peril code | code | 4 |
| priority | int | 3 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Reinsurance team.
