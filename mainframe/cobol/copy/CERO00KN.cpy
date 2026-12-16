      * ==================================================================
      * COPYBOOK : CERO00KN - EMEA OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO00KN.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(12).
           05  CERO-CREATED-TS            PIC X(26).
           05  CERO-STATUS-CODE           PIC X(3).
           05  CERO-LIEN-FLAG             PIC X.
           05  CERO-LINE-COUNT            PIC S9(9) COMP.
           05  CERO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERO-APPROVED-FLAG         PIC X.
           05  CERO-VESSEL-NAME           PIC X(40).
           05  CERO-FILLER          PIC X(39).
