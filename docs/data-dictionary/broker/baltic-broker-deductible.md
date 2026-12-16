# Baltic Broker Deductible

The nightly batch picks up open baltic broker deductible records and carries them into the bordereau extract.
Every change to a baltic broker deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Underwriting team.
