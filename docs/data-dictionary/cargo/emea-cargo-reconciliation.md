# Emea Cargo Reconciliation

Every change to a emea cargo reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea cargo reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| priority | int | 3 |
| created by | str | 12 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
