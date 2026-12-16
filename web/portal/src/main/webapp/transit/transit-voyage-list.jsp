<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-voyage-list: transit voyage for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Voyage" />
</jsp:include>
<div class="qnm-page qnm-transit-voyage">
  <h1>Transit Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Transit ref</th>
      <th>Approved flag</th>
      <th>Contact email</th>
      <th>Port of loading</th>
      <th>Country code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitVoyage.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitVoyage.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-voyage.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVoyage.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitVoyage.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-voyage.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitVoyage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitVoyage.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${transitVoyage.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-voyage.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(transitVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${transitVoyage.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-voyage.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(transitVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${transitVoyage.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-voyage.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitVoyage.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-voyage.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVoyage.portOfLoading == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitVoyage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
