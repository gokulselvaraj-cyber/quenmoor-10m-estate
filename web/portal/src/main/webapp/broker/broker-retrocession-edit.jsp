<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-retrocession-edit: broker retrocession when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Retrocession" />
</jsp:include>
<div class="qnm-page qnm-broker-retrocession">
  <h1>Broker Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Broker ref</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
      <th>Contact email</th>
      <th>Peril code</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(brokerRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${brokerRetrocession.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.brokerRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRetrocession.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRetrocession.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerRetrocession.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerRetrocession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${brokerRetrocession.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerRetrocession.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerRetrocession.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(brokerRetrocession.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerRetrocession.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerRetrocession.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerRetrocession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerRetrocession.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRetrocession.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRetrocession.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.retrocessionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerRetrocession.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerRetrocession.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerRetrocession.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
