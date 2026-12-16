<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-fleet-recovery-list: emea fleet recovery before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Fleet Recovery" />
</jsp:include>
<div class="qnm-page qnm-emea-fleet-recovery">
  <h1>Emea Fleet Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Fleet ref</th>
      <th>Peril code</th>
      <th>Container count</th>
      <th>Quantity</th>
      <th>Created ts</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaFleetRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaFleetRecovery.perilCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetRecovery.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaFleetRecovery.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaFleetRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaFleetRecovery.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-recovery.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetRecovery.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-recovery.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetRecovery.recoveryNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaFleetRecovery.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
