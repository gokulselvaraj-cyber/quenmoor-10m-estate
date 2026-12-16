<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-exclusion-edit: storage exclusion so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Exclusion" />
</jsp:include>
<div class="qnm-page qnm-storage-exclusion">
  <h1>Storage Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Storage ref</th>
      <th>Vessel name</th>
      <th>Expiry date</th>
      <th>Quantity</th>
      <th>Rate pct</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageExclusion.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-exclusion.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExclusion.expiryDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExclusion.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageExclusion.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageExclusion.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExclusion.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExclusion.contactEmail == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExclusion.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageExclusion.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-exclusion.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExclusion.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExclusion.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExclusion.exclusionNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExclusion.exclusionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExclusion.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-exclusion.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageExclusion.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-exclusion.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageExclusion.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
