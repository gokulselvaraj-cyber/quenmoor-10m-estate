# Apac Transit Journal

The apac transit journal is created when the broker binds cover and is closed once the final settlement is posted.
The apac transit journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Underwriting team.
