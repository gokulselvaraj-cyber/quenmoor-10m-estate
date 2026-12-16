<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-lineslip-list: emea storage lineslip when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Lineslip" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-lineslip">
  <h1>Emea Storage Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Storage ref</th>
      <th>Broker ref</th>
      <th>Deductible amount</th>
      <th>Peril code</th>
      <th>Insured name</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaStorageLineslip.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaStorageLineslip.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-lineslip.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(emeaStorageLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:if test="${emeaStorageLineslip.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-lineslip.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLineslip.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-lineslip.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLineslip.lineslipNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLineslip.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-lineslip.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLineslip.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-lineslip.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLineslip.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-lineslip.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLineslip.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-lineslip.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaStorageLineslip.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaStorageLineslip.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-lineslip.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLineslip.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-lineslip.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLineslip.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLineslip.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLineslip.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-lineslip.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageLineslip.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-lineslip.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaStorageLineslip.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaStorageLineslip.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaStorageLineslip.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaStorageLineslip.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageLineslip.remarks == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLineslip.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLineslip.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-lineslip.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLineslip.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLineslip.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageLineslip.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-lineslip.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaStorageLineslip.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${emeaStorageLineslip.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-lineslip.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageLineslip.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLineslip.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageLineslip.containerCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageLineslip.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageLineslip.insuredName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
