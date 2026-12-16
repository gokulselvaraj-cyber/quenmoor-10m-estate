# Emea2Project Retrocession

Every change to a emea2project retrocession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2project retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| line count | int | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| tax amount | dec | 13 |
| country code | code | 2 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Underwriting team.
