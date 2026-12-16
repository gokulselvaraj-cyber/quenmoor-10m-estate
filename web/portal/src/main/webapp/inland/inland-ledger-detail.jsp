<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-ledger-detail: inland ledger for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Ledger" />
</jsp:include>
<div class="qnm-page qnm-inland-ledger">
  <h1>Inland Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Vessel name</th>
      <th>Cancelled flag</th>
      <th>Voyage ref</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandLedger.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandLedger.countryCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(inlandLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandLedger.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandLedger.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandLedger.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandLedger.ledgerNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandLedger.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandLedger.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandLedger.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandLedger.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandLedger.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandLedger.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandLedger.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandLedger.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandLedger.approvedFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(inlandLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandLedger.inlandRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandLedger.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-ledger.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandLedger.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${inlandLedger.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandLedger.insuredName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.insuredName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
