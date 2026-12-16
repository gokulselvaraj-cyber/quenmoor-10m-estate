# Gulf1Offshore Cancellation

Underwriting authority limits apply to the gulf1offshore cancellation; amounts above the limit go to a referral queue.
Every change to a gulf1offshore cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| line count | int | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Operations team.
