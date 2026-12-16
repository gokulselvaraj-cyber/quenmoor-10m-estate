# Iberia Storage Incident

The nightly batch picks up open iberia storage incident records and carries them into the bordereau extract.
Every change to a iberia storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 10 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |

Owner: Claims team.
