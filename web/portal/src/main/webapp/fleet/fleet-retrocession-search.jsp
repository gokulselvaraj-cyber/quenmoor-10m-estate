<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-retrocession-search: fleet retrocession for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Retrocession" />
</jsp:include>
<div class="qnm-page qnm-fleet-retrocession">
  <h1>Fleet Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Fleet ref</th>
      <th>Country code</th>
      <th>Effective date</th>
      <th>Deductible amount</th>
      <th>Insured name</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetRetrocession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${fleetRetrocession.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.surveyorRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetRetrocession.effectiveDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetRetrocession.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRetrocession.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-retrocession.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetRetrocession.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetRetrocession.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetRetrocession.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-retrocession.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRetrocession.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRetrocession.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetRetrocession.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-retrocession.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
