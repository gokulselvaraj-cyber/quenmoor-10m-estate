# Baltic Inland Warranty

Every change to a baltic inland warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic inland warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Underwriting team.
