<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-carrier-list: emea offshore carrier for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Carrier" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-carrier">
  <h1>Emea Offshore Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Offshore ref</th>
      <th>Voyage ref</th>
      <th>Line count</th>
      <th>Created by</th>
      <th>Updated ts</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaOffshoreCarrier.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreCarrier.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCarrier.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCarrier.carrierNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCarrier.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCarrier.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaOffshoreCarrier.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaOffshoreCarrier.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreCarrier.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCarrier.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCarrier.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-carrier.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCarrier.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCarrier.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-carrier.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCarrier.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-carrier.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCarrier.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCarrier.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCarrier.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCarrier.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-carrier.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCarrier.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCarrier.carrierNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCarrier.carrierNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCarrier.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-carrier.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCarrier.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCarrier.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreCarrier.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCarrier.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCarrier.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-carrier.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaOffshoreCarrier.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaOffshoreCarrier.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaOffshoreCarrier.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaOffshoreCarrier.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaOffshoreCarrier.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaOffshoreCarrier.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(emeaOffshoreCarrier.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
