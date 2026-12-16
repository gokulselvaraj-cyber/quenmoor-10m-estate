# Iberia1Transit Exclusion

The nightly batch picks up open iberia1transit exclusion records and carries them into the bordereau extract.
Every change to a iberia1transit exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| effective date | date | 8 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Underwriting team.
