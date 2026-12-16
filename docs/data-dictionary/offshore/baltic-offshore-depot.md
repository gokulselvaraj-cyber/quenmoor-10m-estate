# Baltic Offshore Depot

The nightly batch picks up open baltic offshore depot records and carries them into the bordereau extract.
Every change to a baltic offshore depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Finance team.
