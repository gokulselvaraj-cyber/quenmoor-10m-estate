# Iberia1Broker Ledger

Every change to a iberia1broker ledger is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1broker ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
