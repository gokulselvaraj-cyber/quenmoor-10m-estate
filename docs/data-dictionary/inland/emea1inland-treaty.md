# Emea1Inland Treaty

Every change to a emea1inland treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1inland treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.
