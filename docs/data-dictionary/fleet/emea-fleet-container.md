# Emea Fleet Container

The nightly batch picks up open emea fleet container records and carries them into the bordereau extract.
The emea fleet container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| priority | int | 3 |
| sum insured | dec | 15 |
| line count | int | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
