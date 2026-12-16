# Emea1Liability Peril

The nightly batch picks up open emea1liability peril records and carries them into the bordereau extract.
Every change to a emea1liability peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Underwriting team.
