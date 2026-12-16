<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-allocation-search: storage allocation for the claims handler queue --%>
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
    <c:when test="${storageAllocation.allocationNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAllocation.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-allocation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageAllocation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${storageAllocation.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-allocation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageAllocation.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAllocation.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-allocation.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-allocation.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageAllocation.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-allocation.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageAllocation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${storageAllocation.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAllocation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
