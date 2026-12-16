# Nordic1Reinsurance Slip

Every change to a nordic1reinsurance slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1reinsurance slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 10 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| container count | int | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
