      * ==================================================================
      * COPYBOOK : VOYF0390 - IBERIA FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF0390.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(12).
           05  VOYF-LIEN-FLAG             PIC X.
           05  VOYF-CANCELLED-FLAG        PIC X.
           05  VOYF-EXPIRY-DATE           PIC 9(8).
           05  VOYF-EXPIRY-DATE-R REDEFINES VOYF-EXPIRY-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-PORT-OF-LOADING       PIC X(5).
           05  VOYF-VOYAGE-REF            PIC X(16).
           05  VOYF-APPROVED-FLAG         PIC X.
           05  VOYF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYF-FILLER          PIC X(28).
