# Marine Insured

The marine insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open marine insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| container count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Finance team.
