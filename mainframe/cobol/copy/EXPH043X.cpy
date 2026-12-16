      * ==================================================================
      * COPYBOOK : EXPH043X - BALTIC HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH043X.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(12).
           05  EXPH-QUANTITY              PIC S9(9) COMP.
           05  EXPH-CREATED-BY            PIC X(12).
           05  EXPH-BROKER-REF            PIC X(14).
           05  EXPH-STATUS-CODE           PIC X(3).
           05  EXPH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPH-SURVEYOR-REF          PIC X(12).
           05  EXPH-VESSEL-NAME           PIC X(40).
           05  EXPH-TREATY-REF            PIC X(12).
           05  EXPH-CANCELLED-FLAG        PIC X.
           05  EXPH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-FILLER          PIC X(37).
