# Emea1Marine Rate

Underwriting authority limits apply to the emea1marine rate; amounts above the limit go to a referral queue.
Finance reconciles the emea1marine rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
