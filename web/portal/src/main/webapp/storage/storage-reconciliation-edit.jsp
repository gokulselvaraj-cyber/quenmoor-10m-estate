<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-reconciliation-edit: storage reconciliation for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-storage-reconciliation">
  <h1>Storage Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Storage ref</th>
      <th>Country code</th>
      <th>Quantity</th>
      <th>Gross amount</th>
      <th>Effective date</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageReconciliation.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReconciliation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageReconciliation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${storageReconciliation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageReconciliation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${storageReconciliation.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageReconciliation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${storageReconciliation.reconciliationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageReconciliation.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-reconciliation.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageReconciliation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReconciliation.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageReconciliation.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReconciliation.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReconciliation.approvedFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReconciliation.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageReconciliation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageReconciliation.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-reconciliation.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageReconciliation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${storageReconciliation.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReconciliation.reconciliationNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageReconciliation.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageReconciliation.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReconciliation.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReconciliation.portOfLoading == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageReconciliation.storageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.storageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
