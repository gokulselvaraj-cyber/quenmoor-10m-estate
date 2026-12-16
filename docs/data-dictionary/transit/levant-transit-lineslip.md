# Levant Transit Lineslip

Underwriting authority limits apply to the levant transit lineslip; amounts above the limit go to a referral queue.
Every change to a levant transit lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Underwriting team.
