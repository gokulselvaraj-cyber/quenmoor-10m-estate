# Gulf1Storage Manifest

The nightly batch picks up open gulf1storage manifest records and carries them into the bordereau extract.
Finance reconciles the gulf1storage manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
