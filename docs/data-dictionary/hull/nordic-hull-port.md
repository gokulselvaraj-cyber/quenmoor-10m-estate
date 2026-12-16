# Nordic Hull Port

The nightly batch picks up open nordic hull port records and carries them into the bordereau extract.
Every change to a nordic hull port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
