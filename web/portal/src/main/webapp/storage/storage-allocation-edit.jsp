<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-allocation-edit: storage allocation so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Allocation" />
</jsp:include>
<div class="qnm-page qnm-storage-allocation">
  <h1>Storage Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Storage ref</th>
      <th>Updated ts</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
      <th>Tax amount</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageAllocation.allocationNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAllocation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-allocation.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.allocationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageAllocation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageAllocation.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-allocation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-allocation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-allocation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageAllocation.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageAllocation.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storageAllocation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(storageAllocation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${storageAllocation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-allocation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.allocationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageAllocation.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAllocation.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-allocation.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageAllocation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageAllocation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageAllocation.surveyorRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(storageAllocation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${storageAllocation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.tax-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
