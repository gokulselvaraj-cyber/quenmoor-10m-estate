# Iberia Reinsurance Cession

The nightly batch picks up open iberia reinsurance cession records and carries them into the bordereau extract.
Every change to a iberia reinsurance cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
