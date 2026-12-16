# Emea Marine Accumulation

The nightly batch picks up open emea marine accumulation records and carries them into the bordereau extract.
Every change to a emea marine accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| created by | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Underwriting team.
