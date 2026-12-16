<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-allocation-edit: marine allocation once the treaty year rolls over --%>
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
  <c:if test="${marineAllocation.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-allocation.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="allocationNo">Allocation no</label>
    <input type="text" id="allocationNo" name="allocationNo" value="${fn:escapeXml(marineAllocation.allocationNo)}" />
    <span class="hint"><fmt:message key="hint.allocation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineAllocation.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${marineAllocation.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-allocation.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineAllocation.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-allocation.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(marineAllocation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(marineAllocation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${marineAllocation.allocationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAllocation.marineRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAllocation.marineRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
