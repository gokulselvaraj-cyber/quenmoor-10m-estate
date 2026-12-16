# Nordic Hull Manifest

The nightly batch picks up open nordic hull manifest records and carries them into the bordereau extract.
The nightly batch picks up open nordic hull manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| net amount | dec | 15 |

Owner: Claims team.
