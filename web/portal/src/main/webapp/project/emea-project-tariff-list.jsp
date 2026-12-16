<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-tariff-list: emea project tariff for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Tariff" />
</jsp:include>
<div class="qnm-page qnm-emea-project-tariff">
  <h1>Emea Project Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Project ref</th>
      <th>Container count</th>
      <th>Net amount</th>
      <th>Surveyor ref</th>
      <th>Broker ref</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectTariff.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-tariff.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectTariff.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaProjectTariff.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaProjectTariff.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectTariff.projectRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaProjectTariff.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaProjectTariff.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaProjectTariff.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-tariff.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectTariff.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-tariff.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectTariff.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectTariff.updatedTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaProjectTariff.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaProjectTariff.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-tariff.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectTariff.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-tariff.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectTariff.tariffNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaProjectTariff.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectTariff.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectTariff.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-tariff.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectTariff.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectTariff.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-tariff.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaProjectTariff.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaProjectTariff.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaProjectTariff.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaProjectTariff.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectTariff.tariffNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaProjectTariff.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectTariff.perilCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectTariff.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-tariff.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectTariff.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-tariff.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectTariff.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectTariff.perilCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectTariff.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectTariff.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-tariff.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaProjectTariff.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectTariff.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectTariff.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
