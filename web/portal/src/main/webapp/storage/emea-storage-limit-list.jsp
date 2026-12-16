<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-limit-list: emea storage limit after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Limit" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-limit">
  <h1>Emea Storage Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Storage ref</th>
      <th>Expiry date</th>
      <th>Currency code</th>
      <th>Line count</th>
      <th>Remarks</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaStorageLimit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaStorageLimit.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLimit.lineCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLimit.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(emeaStorageLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageLimit.containerCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLimit.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLimit.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.limitNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLimit.limitNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLimit.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-limit.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLimit.limitNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLimit.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaStorageLimit.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageLimit.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLimit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(emeaStorageLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <c:if test="${emeaStorageLimit.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-limit.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaStorageLimit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaStorageLimit.limitNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.limit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(emeaStorageLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <c:if test="${emeaStorageLimit.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLimit.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLimit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLimit.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLimit.containerCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLimit.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageLimit.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaStorageLimit.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaStorageLimit.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaStorageLimit.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${emeaStorageLimit.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLimit.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-limit.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaStorageLimit.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaStorageLimit.limitNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-limit.limit-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
