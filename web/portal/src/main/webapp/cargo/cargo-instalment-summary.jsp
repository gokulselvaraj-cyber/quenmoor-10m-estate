<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-instalment-summary: cargo instalment before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Instalment" />
</jsp:include>
<div class="qnm-page qnm-cargo-instalment">
  <h1>Cargo Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Cargo ref</th>
      <th>Cargo class</th>
      <th>Cancelled flag</th>
      <th>Settlement date</th>
      <th>Expiry date</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoInstalment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoInstalment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${cargoInstalment.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-instalment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInstalment.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInstalment.instalmentNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.instalmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInstalment.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-instalment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInstalment.instalmentNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoInstalment.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInstalment.cargoClass == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInstalment.createdBy == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInstalment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-instalment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInstalment.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-instalment.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInstalment.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-instalment.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInstalment.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoInstalment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInstalment.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoInstalment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInstalment.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoInstalment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInstalment.approvedFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInstalment.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoInstalment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoInstalment.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoInstalment.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoInstalment.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoInstalment.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoInstalment.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInstalment.statusCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInstalment.statusCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
