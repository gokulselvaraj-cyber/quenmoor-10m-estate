# Emea2Storage Route

The nightly batch picks up open emea2storage route records and carries them into the bordereau extract.
Every change to a emea2storage route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| currency code | code | 3 |

Owner: Reinsurance team.
