      * ==================================================================
      * COPYBOOK : VESH000D - HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH000D.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(16).
           05  VESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESH-CREATED-BY            PIC X(12).
           05  VESH-CANCELLED-FLAG        PIC X.
           05  VESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESH-LIEN-FLAG             PIC X.
           05  VESH-BROKER-REF            PIC X(14).
           05  VESH-VOYAGE-REF            PIC X(16).
           05  VESH-FILLER          PIC X(29).
