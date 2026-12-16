      * ==================================================================
      * COPYBOOK : VOYF04D0 - BALTIC FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF04D0.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(12).
           05  VOYF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYF-REMARKS               PIC X(120).
           05  VOYF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYF-EFFECTIVE-DATE        PIC 9(8).
           05  VOYF-EFFECTIVE-DATE-R REDEFINES VOYF-EFFECTIVE-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-CANCELLED-FLAG        PIC X.
           05  VOYF-LIEN-FLAG             PIC X.
           05  VOYF-TREATY-REF            PIC X(12).
           05  VOYF-UPDATED-TS            PIC X(26).
           05  VOYF-APPROVED-FLAG         PIC X.
           05  VOYF-PERIL-CODE            PIC X(4).
           05  VOYF-STATUS-CODE           PIC X(3).
           05  VOYF-FILLER          PIC X(28).
