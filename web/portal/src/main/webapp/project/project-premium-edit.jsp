<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-premium-edit: project premium for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Premium" />
</jsp:include>
<div class="qnm-page qnm-project-premium">
  <h1>Project Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Project ref</th>
      <th>Lien flag</th>
      <th>Net amount</th>
      <th>Surveyor ref</th>
      <th>Settlement date</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectPremium.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPremium.cancelledFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPremium.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPremium.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPremium.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPremium.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(projectPremium.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${projectPremium.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-premium.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPremium.sumInsured == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectPremium.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${projectPremium.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-premium.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectPremium.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectPremium.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${projectPremium.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-premium.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.premiumNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectPremium.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(projectPremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:if test="${projectPremium.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectPremium.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectPremium.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${projectPremium.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPremium.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPremium.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPremium.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-premium.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-premium.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPremium.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPremium.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPremium.premiumNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-premium.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPremium.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPremium.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectPremium.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${projectPremium.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPremium.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-premium.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectPremium.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectPremium.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPremium.netAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPremium.netAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
