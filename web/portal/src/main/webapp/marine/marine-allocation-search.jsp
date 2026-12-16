<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-allocation-search: marine allocation after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Allocation" />
</jsp:include>
<div class="qnm-page qnm-marine-allocation">
  <h1>Marine Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Marine ref</th>
      <th>Status code</th>
      <th>Gross amount</th>
      <th>Cancelled flag</th>
      <th>Surveyor ref</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineAllocation.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineAllocation.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-allocation.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineAllocation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineAllocation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineAllocation.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineAllocation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAllocation.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAllocation.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAllocation.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-allocation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${marineAllocation.allocationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineAllocation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-allocation.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAllocation.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAllocation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAllocation.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-allocation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineAllocation.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-allocation.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineAllocation.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-allocation.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAllocation.vesselName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAllocation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineAllocation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
