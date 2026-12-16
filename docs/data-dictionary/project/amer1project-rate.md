# Amer1Project Rate

Every change to a amer1project rate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1project rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Reinsurance team.
