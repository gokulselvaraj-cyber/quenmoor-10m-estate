<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-cancellation-edit: storage cancellation when the vessel changes flag --%>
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
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCancellation.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageCancellation.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cancellation.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCancellation.storageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCancellation.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCancellation.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageCancellation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageCancellation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageCancellation.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${storageCancellation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cancellation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cancellation.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cancellation.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCancellation.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCancellation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCancellation.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cancellation.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cancellation.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCancellation.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageCancellation.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
