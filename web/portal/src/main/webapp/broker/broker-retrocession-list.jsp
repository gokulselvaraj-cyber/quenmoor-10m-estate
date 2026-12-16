<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-retrocession-list: broker retrocession ahead of the audit cut-off --%>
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
  <c:if test="${brokerRetrocession.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerRetrocession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${brokerRetrocession.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerRetrocession.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerRetrocession.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerRetrocession.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRetrocession.lineCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.portOfLoading == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRetrocession.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRetrocession.portOfLoading == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerRetrocession.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerRetrocession.retrocessionNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.expiryDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRetrocession.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerRetrocession.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerRetrocession.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.retrocessionNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.retrocessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(brokerRetrocession.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(brokerRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${brokerRetrocession.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerRetrocession.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerRetrocession.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRetrocession.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
