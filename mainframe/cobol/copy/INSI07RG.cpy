      * ==================================================================
      * COPYBOOK : INSI07RG - IBERIA1INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI07RG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-BROKER-REF            PIC X(14).
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-CANCELLED-FLAG        PIC X.
           05  INSI-VESSEL-NAME           PIC X(40).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-FILLER          PIC X(20).
