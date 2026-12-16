# Emea1Reinsurance Reconciliation

Underwriting authority limits apply to the emea1reinsurance reconciliation; amounts above the limit go to a referral queue.
Every change to a emea1reinsurance reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 16 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |
| country code | code | 2 |
| created by | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
