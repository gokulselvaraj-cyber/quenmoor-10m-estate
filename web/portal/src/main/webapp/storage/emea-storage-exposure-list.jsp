<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-exposure-list: emea storage exposure for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Exposure" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-exposure">
  <h1>Emea Storage Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Storage ref</th>
      <th>Gross amount</th>
      <th>Rate pct</th>
      <th>Quantity</th>
      <th>Settlement date</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaStorageExposure.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageExposure.exposureNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageExposure.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageExposure.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-exposure.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageExposure.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-exposure.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageExposure.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageExposure.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageExposure.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageExposure.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageExposure.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-exposure.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageExposure.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
