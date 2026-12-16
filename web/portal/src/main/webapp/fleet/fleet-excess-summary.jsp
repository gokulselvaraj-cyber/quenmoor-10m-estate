<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-excess-summary: fleet excess so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Excess" />
</jsp:include>
<div class="qnm-page qnm-fleet-excess">
  <h1>Fleet Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Fleet ref</th>
      <th>Broker ref</th>
      <th>Approved flag</th>
      <th>Rate pct</th>
      <th>Sum insured</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetExcess.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-excess.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${fleetExcess.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-excess.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetExcess.cancelledFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExcess.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetExcess.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetExcess.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExcess.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetExcess.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExcess.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetExcess.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetExcess.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExcess.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetExcess.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-excess.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetExcess.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetExcess.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetExcess.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetExcess.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExcess.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetExcess.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-excess.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetExcess.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${fleetExcess.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-excess.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
