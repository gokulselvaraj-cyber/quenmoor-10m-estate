# Amer1Project Limit

Every change to a amer1project limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1project limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 16 |
| created by | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
