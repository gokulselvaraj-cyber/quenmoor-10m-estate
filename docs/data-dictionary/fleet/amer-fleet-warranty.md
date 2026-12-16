# Amer Fleet Warranty

Underwriting authority limits apply to the amer fleet warranty; amounts above the limit go to a referral queue.
Every change to a amer fleet warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| status code | code | 3 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
