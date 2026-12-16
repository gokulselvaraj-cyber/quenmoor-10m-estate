      * ==================================================================
      * COPYBOOK : PAYO01FS - APAC OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO01FS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(12).
           05  PAYO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYO-BROKER-REF            PIC X(14).
           05  PAYO-CURRENCY-CODE         PIC X(3).
           05  PAYO-APPROVED-FLAG         PIC X.
           05  PAYO-LINE-COUNT            PIC S9(9) COMP.
           05  PAYO-LIEN-FLAG             PIC X.
           05  PAYO-STATUS-CODE           PIC X(3).
           05  PAYO-VESSEL-NAME           PIC X(40).
           05  PAYO-FILLER          PIC X(32).
