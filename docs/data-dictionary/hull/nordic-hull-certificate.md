# Nordic Hull Certificate

Underwriting authority limits apply to the nordic hull certificate; amounts above the limit go to a referral queue.
Finance reconciles the nordic hull certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| created by | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| status code | code | 3 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
