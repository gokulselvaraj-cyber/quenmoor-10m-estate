# Gulf Broker Clause

Underwriting authority limits apply to the gulf broker clause; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf broker clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| cargo class | code | 4 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Operations team.
