# Emea1Project Claim

Every change to a emea1project claim is written to the audit table with the user id and a timestamp.
The emea1project claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| country code | code | 2 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
