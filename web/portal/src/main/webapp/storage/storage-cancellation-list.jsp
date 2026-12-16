<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-cancellation-list: storage cancellation so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Cancellation" />
</jsp:include>
<div class="qnm-page qnm-storage-cancellation">
  <h1>Storage Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Storage ref</th>
      <th>Priority</th>
      <th>Tax amount</th>
      <th>Vessel name</th>
      <th>Currency code</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(storageCancellation.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageCancellation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCancellation.cancellationNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageCancellation.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${storageCancellation.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cancellation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cancellation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cancellation.priority.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cancellation.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(storageCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCancellation.storageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCancellation.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageCancellation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${storageCancellation.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageCancellation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCancellation.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCancellation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${storageCancellation.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageCancellation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageCancellation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageCancellation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${storageCancellation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.tax-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
