# Baltic1Liability Warranty

Underwriting authority limits apply to the baltic1liability warranty; amounts above the limit go to a referral queue.
Every change to a baltic1liability warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
