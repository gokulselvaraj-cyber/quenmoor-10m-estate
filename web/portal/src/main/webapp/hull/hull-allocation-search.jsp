<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-allocation-search: hull allocation so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Allocation" />
</jsp:include>
<div class="qnm-page qnm-hull-allocation">
  <h1>Hull Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Hull ref</th>
      <th>Net amount</th>
      <th>Reserve amount</th>
      <th>Cargo class</th>
      <th>Effective date</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="allocationNo">Allocation no</label>
    <input type="text" id="allocationNo" name="allocationNo" value="${fn:escapeXml(hullAllocation.allocationNo)}" />
    <span class="hint"><fmt:message key="hint.allocation-no" /></span>
  </div>
  <c:if test="${hullAllocation.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-allocation.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullAllocation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-allocation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullAllocation.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-allocation.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullAllocation.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-allocation.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullAllocation.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAllocation.cargoClass == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAllocation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAllocation.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-allocation.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullAllocation.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-allocation.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAllocation.hullRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAllocation.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAllocation.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-allocation.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullAllocation.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-allocation.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="allocationNo">Allocation no</label>
    <input type="text" id="allocationNo" name="allocationNo" value="${fn:escapeXml(hullAllocation.allocationNo)}" />
    <span class="hint"><fmt:message key="hint.allocation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullAllocation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullAllocation.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
