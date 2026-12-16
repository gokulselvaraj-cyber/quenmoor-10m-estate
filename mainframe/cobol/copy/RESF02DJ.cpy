      * ==================================================================
      * COPYBOOK : RESF02DJ - NORDIC FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF02DJ.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(12).
           05  RESF-CURRENCY-CODE         PIC X(3).
           05  RESF-LIEN-FLAG             PIC X.
           05  RESF-BROKER-REF            PIC X(14).
           05  RESF-INSURED-NAME          PIC X(60).
           05  RESF-CANCELLED-FLAG        PIC X.
           05  RESF-PRIORITY              PIC S9(9) COMP.
           05  RESF-STATUS-CODE           PIC X(3).
           05  RESF-PORT-OF-LOADING       PIC X(5).
           05  RESF-FILLER          PIC X(23).
