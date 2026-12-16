# Emea2Offshore Reconciliation

The nightly batch picks up open emea2offshore reconciliation records and carries them into the bordereau extract.
Every change to a emea2offshore reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 16 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| created by | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
