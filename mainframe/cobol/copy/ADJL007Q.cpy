      * ==================================================================
      * COPYBOOK : ADJL007Q - LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL007Q.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(10).
           05  ADJL-VOYAGE-REF            PIC X(16).
           05  ADJL-LIEN-FLAG             PIC X.
           05  ADJL-LINE-COUNT            PIC S9(9) COMP.
           05  ADJL-CREATED-BY            PIC X(12).
           05  ADJL-PERIL-CODE            PIC X(4).
           05  ADJL-REMARKS               PIC X(120).
           05  ADJL-QUANTITY              PIC S9(9) COMP.
           05  ADJL-FILLER          PIC X(30).
