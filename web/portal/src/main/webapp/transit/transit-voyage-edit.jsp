<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-voyage-edit: transit voyage when the surveyor report arrives --%>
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
  <c:if test="${transitVoyage.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-voyage.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitVoyage.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${transitVoyage.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitVoyage.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-voyage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitVoyage.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-voyage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitVoyage.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-voyage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVoyage.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVoyage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitVoyage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitVoyage.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-voyage.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
