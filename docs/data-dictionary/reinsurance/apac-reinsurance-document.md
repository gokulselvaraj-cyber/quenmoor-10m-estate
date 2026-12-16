# Apac Reinsurance Document

The apac reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac reinsurance document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
