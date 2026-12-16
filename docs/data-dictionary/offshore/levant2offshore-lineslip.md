# Levant2Offshore Lineslip

Every change to a levant2offshore lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2offshore lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 16 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Claims team.
