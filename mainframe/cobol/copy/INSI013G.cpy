      * ==================================================================
      * COPYBOOK : INSI013G - EMEA INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI013G.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-VESSEL-NAME           PIC X(40).
           05  INSI-PERIL-CODE            PIC X(4).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-SETTLEMENT-DATE       PIC 9(8).
           05  INSI-SETTLEMENT-DATE-R REDEFINES INSI-SETTLEMENT-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-FILLER          PIC X(20).
