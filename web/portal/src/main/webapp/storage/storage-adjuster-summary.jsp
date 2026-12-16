<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-adjuster-summary: storage adjuster before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Adjuster" />
</jsp:include>
<div class="qnm-page qnm-storage-adjuster">
  <h1>Storage Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Storage ref</th>
      <th>Port of loading</th>
      <th>Lien flag</th>
      <th>Cargo class</th>
      <th>Rate pct</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageAdjuster.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAdjuster.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageAdjuster.adjusterNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAdjuster.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageAdjuster.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(storageAdjuster.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${storageAdjuster.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-adjuster.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-adjuster.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageAdjuster.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAdjuster.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageAdjuster.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageAdjuster.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAdjuster.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageAdjuster.ratePct == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAdjuster.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAdjuster.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.adjusterNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageAdjuster.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageAdjuster.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-adjuster.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageAdjuster.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${storageAdjuster.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-adjuster.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-adjuster.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.adjusterNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageAdjuster.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAdjuster.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
