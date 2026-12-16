<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-manifest-list: broker manifest for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Manifest" />
</jsp:include>
<div class="qnm-page qnm-broker-manifest">
  <h1>Broker Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Broker ref</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
      <th>Cancelled flag</th>
      <th>Rate pct</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerManifest.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-manifest.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerManifest.ratePct == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerManifest.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerManifest.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-manifest.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerManifest.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-manifest.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerManifest.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerManifest.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerManifest.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${brokerManifest.manifestNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerManifest.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-manifest.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerManifest.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-manifest.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerManifest.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerManifest.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerManifest.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerManifest.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-manifest.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerManifest.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerManifest.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${brokerManifest.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-manifest.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerManifest.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerManifest.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerManifest.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-manifest.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerManifest.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerManifest.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerManifest.lienFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerManifest.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
