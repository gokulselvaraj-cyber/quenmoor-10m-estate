# Levant Broker Instalment

Every change to a levant broker instalment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant broker instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| peril code | code | 4 |
| currency code | code | 3 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Reinsurance team.
