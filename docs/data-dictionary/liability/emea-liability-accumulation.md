# Emea Liability Accumulation

Every change to a emea liability accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea liability accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
