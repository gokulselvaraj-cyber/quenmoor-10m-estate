# Emea2Hull Allocation

The nightly batch picks up open emea2hull allocation records and carries them into the bordereau extract.
Every change to a emea2hull allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
